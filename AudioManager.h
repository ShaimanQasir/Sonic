    #pragma once
    #include <SFML/Audio.hpp>
    #include <iostream>
    #include <string>

    using namespace std;
    using namespace sf;

    class AudioManager {
    private:

        SoundBuffer* soundBuffers;
        Sound* sounds;
        string* soundNames;
        int maxSounds;
        int soundCount;

        Music* music;
        string* musicNames;
        int maxMusic;
        int musicCount;  //For levels

        float volumeSFX;                         
        float volumeMusic;                       
        bool muted;                              

    public:
        AudioManager() : volumeSFX(100.f), volumeMusic(50.f), muted(false), soundCount(0), musicCount(0), maxSounds(50), maxMusic(5) {

            soundBuffers = new SoundBuffer[maxSounds];
            sounds = new Sound[maxSounds];
            soundNames = new string[maxSounds];

            music = new Music[maxMusic];
            musicNames = new string[maxMusic];

        }

        ~AudioManager() {
            delete[] soundBuffers;
            delete[] sounds;
            delete[] soundNames;
            delete[] music;
            delete[] musicNames;
        }


        int findSoundIndex(const string& filename) {
            for (int i = 0; i < soundCount; i++) {
                if (soundNames[i] == filename) {
                    return i;
                }
            }
            return -1;  
        }

        void preloadAllGameSounds() {

            //Movement sounds
            preloadSound("Audio/Jump.wav");
            preloadSound("Audio/Flying.wav");

            //Switch sounds
            preloadSound("Audio/SonicMain.mp3");
            preloadSound("Audio/KnucklesMain.mp3");
            preloadSound("Audio/TailsMain.mp3");

            //Game event sounds
            preloadSound("Audio/Ring.wav");
            preloadSound("Audio/Spikes.wav");
            preloadSound("Audio/SignPost.wav");
            preloadSound("Audio/ScoreTotal.wav");
            preloadSound("Audio/EnemyHit.mp3");
		    preloadSound("Audio/Shot.wav"); 
        }
        int findMusicIndex(const string& filename) {
            for (int i = 0; i < musicCount; i++) {
                if (musicNames[i] == filename) {
                    return i;
                }
            }
            return -1;  
        }

        Sound& getSound(const string& filename) {
            int index = findSoundIndex(filename);

            //Check if the sound is already loaded
            if (index >= 0) {
                return sounds[index];
            }

            //Check if we have space for a new sound
            if (soundCount >= maxSounds) {
                cout << "Warning: Maximum number of sounds reached. Cannot load: " << filename << endl;
                static Sound dummySound;
                return dummySound;
            }

            //Load new sound buffer and create sound
            if (!soundBuffers[soundCount].loadFromFile(filename)) {
                cout << "Failed to load sound effect: " << filename << endl;
                static Sound dummySound;
                return dummySound;
            }

            //Create a sound using the buffer
            sounds[soundCount].setBuffer(soundBuffers[soundCount]);
            sounds[soundCount].setVolume(muted ? 0.f : volumeSFX);

            //Store in arrays
            soundNames[soundCount] = filename;
            soundCount++;
            return sounds[soundCount - 1];
        }

        //Load and play a music track
        void playMusic(const string& filename, bool loop = true) {

            stopMusic();

            int index = findMusicIndex(filename);
            //Check if music is already loaded
            if (index < 0) {
                //Check if we have space for a new music track
                if (musicCount >= maxMusic) {
                    cout << "Warning: Maximum number of music tracks reached. Cannot load: " << filename << endl;
                    return;
                }

                //Create and load new music
                if (!music[musicCount].openFromFile(filename)) {
                    cout << "Failed to load music: " << filename << endl;
                    return;
                }

                // Store in arrays
                musicNames[musicCount] = filename;
                index = musicCount;
                musicCount++;
            }

            // Set properties and play
            music[index].setLoop(loop);
            music[index].setVolume(muted ? 0.f : volumeMusic);
            music[index].play();
        }

        // Stop the currently playing music
        void stopMusic() {
            for (int i = 0; i < musicCount; i++) {
                if (music[i].getStatus() == Music::Playing) {
                    music[i].stop();
                }
            }
        }

        void pauseAll() {
            for (int i = 0; i < soundCount; i++) {
                if (sounds[i].getStatus() == Sound::Playing) {
                    sounds[i].pause();
                }
            }

            for (int i = 0; i < musicCount; i++) {
                if (music[i].getStatus() == Music::Playing) {
                    music[i].pause();
                }
            }
        }

        void resumeAll() {
            for (int i = 0; i < soundCount; i++) {
                if (sounds[i].getStatus() == Sound::Paused) {
                    sounds[i].play();
                }
            }

            for (int i = 0; i < musicCount; i++) {
                if (music[i].getStatus() == Music::Paused) {
                    music[i].play();
                }
            }
        }

        void setSoundVolume(float volume) {
            volumeSFX = volume;
            if (volumeSFX < 0.f) volumeSFX = 0.f;
            if (volumeSFX > 100.f) volumeSFX = 100.f;

            if (!muted) {
                for (int i = 0; i < soundCount; i++) {
                    sounds[i].setVolume(volumeSFX);
                }
            }
        }

        void setMusicVolume(float volume) {
            volumeMusic = volume;
            if (volumeMusic < 0.f) volumeMusic = 0.f;
            if (volumeMusic > 100.f) volumeMusic = 100.f;

            if (!muted) {
                for (int i = 0; i < musicCount; i++) {
                    music[i].setVolume(volumeMusic);
                }
            }
        }

        void muteAll(bool muteState) {
            muted = muteState;

            float soundVol = muted ? 0.f : volumeSFX;
            float musicVol = muted ? 0.f : volumeMusic;

            for (int i = 0; i < soundCount; i++) {
                sounds[i].setVolume(soundVol);
            }

            for (int i = 0; i < musicCount; i++) {
                music[i].setVolume(musicVol);
            }
        }

        void toggleMute() {
            muteAll(!muted);
        }

        void playSound(const string& filename) {
            Sound& sound = getSound(filename);
            sound.play();
        }

        bool isMusicPlaying(const string& filename) {
            int index = findMusicIndex(filename);
            if (index >= 0) {
                return music[index].getStatus() == Music::Playing;
            }
            return false;
        }

        void preloadSound(const string& filename) {
            getSound(filename);
        }

    

        void unloadSound(const string& filename) {
            int index = findSoundIndex(filename);
            if (index >= 0) {
                soundNames[index] = "";
            }
        }

        void unloadMusic(const string& filename) {
            int index = findMusicIndex(filename);
            if (index >= 0) {
                musicNames[index] = "";
            }
        }

        float getSoundVolume() const { return volumeSFX; }
        float getMusicVolume() const { return volumeMusic; }
        bool isMuted() const { return muted; }
    };
